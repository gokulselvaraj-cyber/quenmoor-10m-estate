# Levant2Project Slip

The nightly batch picks up open levant2project slip records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant2project slip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| project ref | str | 16 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| country code | code | 2 |
| settlement date | date | 8 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| container count | int | 5 |
| lien flag | bool | 1 |
| quantity | int | 9 |

Owner: Underwriting team.
