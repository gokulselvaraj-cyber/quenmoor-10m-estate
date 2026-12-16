# Baltic1Broker Clause

Underwriting authority limits apply to the baltic1broker clause; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic1broker clause records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| broker ref | str | 16 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| line count | int | 5 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |

Owner: Operations team.
