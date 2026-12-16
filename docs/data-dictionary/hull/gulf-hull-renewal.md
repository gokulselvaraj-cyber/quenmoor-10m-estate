# Gulf Hull Renewal

Finance reconciles the gulf hull renewal totals against the ledger at the end of each period.
The nightly batch picks up open gulf hull renewal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| hull ref | str | 10 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| country code | code | 2 |
| created by | str | 12 |
| contact email | str | 80 |
| sum insured | dec | 15 |

Owner: Claims team.
