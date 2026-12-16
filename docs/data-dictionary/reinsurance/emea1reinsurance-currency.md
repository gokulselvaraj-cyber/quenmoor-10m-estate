# Emea1Reinsurance Currency

Underwriting authority limits apply to the emea1reinsurance currency; amounts above the limit go to a referral queue.
Every change to a emea1reinsurance currency is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| reinsurance ref | str | 16 |
| port of discharge | str | 5 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| created by | str | 12 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |

Owner: Underwriting team.
