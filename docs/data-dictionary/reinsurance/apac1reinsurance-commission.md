# Apac1Reinsurance Commission

The nightly batch picks up open apac1reinsurance commission records and carries them into the bordereau extract.
Finance reconciles the apac1reinsurance commission totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| reinsurance ref | str | 12 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| created by | str | 12 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| country code | code | 2 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| remarks | str | 120 |

Owner: Underwriting team.
