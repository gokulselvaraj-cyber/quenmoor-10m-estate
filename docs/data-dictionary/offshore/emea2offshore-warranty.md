# Emea2Offshore Warranty

Underwriting authority limits apply to the emea2offshore warranty; amounts above the limit go to a referral queue.
Every change to a emea2offshore warranty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| offshore ref | str | 12 |
| quantity | int | 9 |
| country code | code | 2 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| created by | str | 12 |
| gross amount | dec | 15 |
| contact email | str | 80 |

Owner: Underwriting team.
