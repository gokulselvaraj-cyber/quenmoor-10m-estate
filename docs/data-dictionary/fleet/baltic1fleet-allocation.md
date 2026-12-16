# Baltic1Fleet Allocation

Every change to a baltic1fleet allocation is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic1fleet allocation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| fleet ref | str | 10 |
| effective date | date | 8 |
| country code | code | 2 |
| line count | int | 5 |
| approved flag | bool | 1 |
| created by | str | 12 |
| status code | code | 3 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
