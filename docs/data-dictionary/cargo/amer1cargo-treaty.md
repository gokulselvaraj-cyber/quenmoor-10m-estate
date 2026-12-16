# Amer1Cargo Treaty

The nightly batch picks up open amer1cargo treaty records and carries them into the bordereau extract.
The nightly batch picks up open amer1cargo treaty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| cargo ref | str | 16 |
| country code | code | 2 |
| peril code | code | 4 |
| insured name | str | 60 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| broker ref | str | 14 |
| port of loading | str | 5 |

Owner: Claims team.
