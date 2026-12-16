# Emea1Offshore Renewal

The nightly batch picks up open emea1offshore renewal records and carries them into the bordereau extract.
The emea1offshore renewal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| offshore ref | str | 16 |
| line count | int | 5 |
| quantity | int | 9 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| priority | int | 3 |
| insured name | str | 60 |
| container count | int | 5 |

Owner: Finance team.
