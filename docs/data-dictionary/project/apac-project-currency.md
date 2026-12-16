# Apac Project Currency

Underwriting authority limits apply to the apac project currency; amounts above the limit go to a referral queue.
Every change to a apac project currency is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| project ref | str | 16 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| priority | int | 3 |

Owner: Reinsurance team.
