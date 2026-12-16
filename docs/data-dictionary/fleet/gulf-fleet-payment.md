# Gulf Fleet Payment

Every change to a gulf fleet payment is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf fleet payment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| fleet ref | str | 10 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| insured name | str | 60 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| country code | code | 2 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| expiry date | date | 8 |

Owner: Operations team.
