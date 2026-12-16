# Apac Marine Certificate

Every change to a apac marine certificate is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac marine certificate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| marine ref | str | 10 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| country code | code | 2 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |

Owner: Finance team.
