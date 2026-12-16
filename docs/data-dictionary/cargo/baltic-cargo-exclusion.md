# Baltic Cargo Exclusion

Underwriting authority limits apply to the baltic cargo exclusion; amounts above the limit go to a referral queue.
Every change to a baltic cargo exclusion is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| cargo ref | str | 10 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| insured name | str | 60 |
| priority | int | 3 |
| created by | str | 12 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |
| container count | int | 5 |

Owner: Reinsurance team.
