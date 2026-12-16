# Apac1Broker Invoice

Every change to a apac1broker invoice is written to the audit table with the user id and a timestamp.
Every change to a apac1broker invoice is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| broker ref | str | 16 |
| country code | code | 2 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| line count | int | 5 |
| quantity | int | 9 |
| reserve amount | dec | 15 |

Owner: Operations team.
