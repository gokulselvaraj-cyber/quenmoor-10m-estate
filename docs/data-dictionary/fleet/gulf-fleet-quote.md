# Gulf Fleet Quote

The gulf fleet quote is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf fleet quote records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| fleet ref | str | 16 |
| peril code | code | 4 |
| insured name | str | 60 |
| country code | code | 2 |
| effective date | date | 8 |
| priority | int | 3 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| container count | int | 5 |

Owner: Reinsurance team.
