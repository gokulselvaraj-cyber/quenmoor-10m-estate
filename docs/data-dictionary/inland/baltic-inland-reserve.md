# Baltic Inland Reserve

Every change to a baltic inland reserve is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic inland reserve; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| inland ref | str | 16 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| priority | int | 3 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| line count | int | 5 |

Owner: Reinsurance team.
