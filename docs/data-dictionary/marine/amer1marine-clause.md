# Amer1Marine Clause

Underwriting authority limits apply to the amer1marine clause; amounts above the limit go to a referral queue.
The amer1marine clause is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| marine ref | str | 12 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |
| line count | int | 5 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |

Owner: Claims team.
