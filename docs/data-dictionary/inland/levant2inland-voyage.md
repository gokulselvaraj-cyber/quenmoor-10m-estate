# Levant2Inland Voyage

The nightly batch picks up open levant2inland voyage records and carries them into the bordereau extract.
Finance reconciles the levant2inland voyage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| inland ref | str | 10 |
| port of loading | str | 5 |
| container count | int | 5 |
| status code | code | 3 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| created by | str | 12 |
| priority | int | 3 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| peril code | code | 4 |

Owner: Reinsurance team.
