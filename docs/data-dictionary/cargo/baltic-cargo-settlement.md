# Baltic Cargo Settlement

Underwriting authority limits apply to the baltic cargo settlement; amounts above the limit go to a referral queue.
Every change to a baltic cargo settlement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| cargo ref | str | 10 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| broker ref | str | 14 |

Owner: Operations team.
