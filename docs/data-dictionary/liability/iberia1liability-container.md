# Iberia1Liability Container

The nightly batch picks up open iberia1liability container records and carries them into the bordereau extract.
Underwriting authority limits apply to the iberia1liability container; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| liability ref | str | 10 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| settlement date | date | 8 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| status code | code | 3 |

Owner: Reinsurance team.
