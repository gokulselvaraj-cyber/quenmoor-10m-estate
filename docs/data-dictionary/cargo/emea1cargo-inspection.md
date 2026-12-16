# Emea1Cargo Inspection

The nightly batch picks up open emea1cargo inspection records and carries them into the bordereau extract.
Finance reconciles the emea1cargo inspection totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| cargo ref | str | 10 |
| effective date | date | 8 |
| vessel name | str | 40 |
| broker ref | str | 14 |
| priority | int | 3 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |

Owner: Finance team.
