# Levant Storage Lineslip

Every change to a levant storage lineslip is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the levant storage lineslip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| storage ref | str | 12 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| effective date | date | 8 |

Owner: Underwriting team.
