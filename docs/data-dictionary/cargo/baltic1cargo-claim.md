# Baltic1Cargo Claim

The nightly batch picks up open baltic1cargo claim records and carries them into the bordereau extract.
The baltic1cargo claim is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| cargo ref | str | 10 |
| gross amount | dec | 15 |
| created by | str | 12 |
| settlement date | date | 8 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| priority | int | 3 |
| contact email | str | 80 |
| quantity | int | 9 |
| broker ref | str | 14 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |

Owner: Claims team.
