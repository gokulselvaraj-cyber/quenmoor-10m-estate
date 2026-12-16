# Levant2Marine Cancellation

The nightly batch picks up open levant2marine cancellation records and carries them into the bordereau extract.
Every change to a levant2marine cancellation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| marine ref | str | 10 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| country code | code | 2 |
| expiry date | date | 8 |
| priority | int | 3 |
| port of loading | str | 5 |

Owner: Operations team.
