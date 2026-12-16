# Iberia Broker Incident

Every change to a iberia broker incident is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia broker incident; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| broker ref | str | 16 |
| expiry date | date | 8 |
| peril code | code | 4 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| settlement date | date | 8 |
| status code | code | 3 |

Owner: Reinsurance team.
