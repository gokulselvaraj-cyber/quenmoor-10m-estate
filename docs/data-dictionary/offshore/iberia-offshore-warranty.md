# Iberia Offshore Warranty

Underwriting authority limits apply to the iberia offshore warranty; amounts above the limit go to a referral queue.
The nightly batch picks up open iberia offshore warranty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| offshore ref | str | 16 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| remarks | str | 120 |

Owner: Underwriting team.
