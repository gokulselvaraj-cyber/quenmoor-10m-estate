# Levant Hull Renewal

The nightly batch picks up open levant hull renewal records and carries them into the bordereau extract.
Finance reconciles the levant hull renewal totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| hull ref | str | 16 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| country code | code | 2 |
| port of loading | str | 5 |
| remarks | str | 120 |
| settlement date | date | 8 |
| priority | int | 3 |
| peril code | code | 4 |
| created by | str | 12 |

Owner: Claims team.
