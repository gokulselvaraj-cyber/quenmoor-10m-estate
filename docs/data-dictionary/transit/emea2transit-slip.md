# Emea2Transit Slip

The emea2transit slip is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea2transit slip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| transit ref | str | 10 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| status code | code | 3 |
| country code | code | 2 |
| broker ref | str | 14 |
| priority | int | 3 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |

Owner: Operations team.
