# Gulf1Hull Binder

The nightly batch picks up open gulf1hull binder records and carries them into the bordereau extract.
Underwriting authority limits apply to the gulf1hull binder; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| hull ref | str | 10 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| currency code | code | 3 |
| quantity | int | 9 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |

Owner: Operations team.
