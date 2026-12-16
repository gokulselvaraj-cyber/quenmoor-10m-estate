# Amer1Inland Clause

Underwriting authority limits apply to the amer1inland clause; amounts above the limit go to a referral queue.
The nightly batch picks up open amer1inland clause records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| inland ref | str | 12 |
| sum insured | dec | 15 |
| status code | code | 3 |
| container count | int | 5 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |

Owner: Underwriting team.
