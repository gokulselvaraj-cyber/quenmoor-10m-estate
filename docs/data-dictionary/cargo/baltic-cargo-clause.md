# Baltic Cargo Clause

The nightly batch picks up open baltic cargo clause records and carries them into the bordereau extract.
Underwriting authority limits apply to the baltic cargo clause; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| cargo ref | str | 10 |
| created by | str | 12 |
| cargo class | code | 4 |
| insured name | str | 60 |
| expiry date | date | 8 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
