ANT
====

Parsing ANT messages
---------------------

When processing ANT messages sent to a compatible interface,
the :cpp:func:`whad::ant::AntMsg::getType` function returns the corresponding
message type (:cpp:enum:`whad::ant::MessageType`). This message type is then used
to process and parse the incoming message.

The following example code shows a message processing function defined for a
compatible interface. The supported commands must also be indicated in the 
interface's capabilities as described in :ref:`cpp_whad_discovery_cap`.

.. code-block:: c

    void process_ble_message(NanoPbMsg message)
    {   
        NanoPbMsg *response = NULL;

        /* Wrap our NanoPbMsg into a AntMsg. */
        whad::ble::AntMsg ant_msg(message);

        switch (ant_msg.getType())
        {
            case whad::ant::MessageType::SetDeviceNumberMsg:
            {
                /* Configure our interface device number ... (custom code) */
                /* ... */

                /* Return a success message. */
                response = new whad::generic::Success();
            }
            break;

            case whad::ant::MessageType::SetDeviceTypeMsg:
            {
                /* Configure our interface device type ... (custom code) */
                /* ... */

                /* Return a success message. */
                response = new whad::generic::Success();               
            }
            break;

            case whad::ant::MessageType::StartMsg:
            {
                /* Start current mode. */
                /* ... */

                /* Return a success message. */
                response = new whad::generic::Success();                 
            }
            break;

            case whad::ant::MessageType::StopMsg:
            {
                /* Stop current mode. */
                /* ... */

                /* Return a success message. */
                response = new whad::generic::Success();                 
            }
            break;

            default:
            {
                /* Return an error message. */
                response = new whad::generic::Error();                  
            }
            break;
        }

        /* Send the response to the host. */
        whad::send(*response);
        delete response;
    }

ANT API reference
------------------

.. doxygennamespace:: whad::ant
    :members: