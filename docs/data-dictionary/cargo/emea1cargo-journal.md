# Emea1Cargo Journal

The nightly batch picks up open emea1cargo journal records and carries them into the bordereau extract.
The emea1cargo journal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| cargo ref | str | 10 |
| effective date | date | 8 |
| container count | int | 5 |
| country code | code | 2 |
| currency code | code | 3 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |

Owner: Operations team.
