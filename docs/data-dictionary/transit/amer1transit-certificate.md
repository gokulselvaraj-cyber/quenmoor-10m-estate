# Amer1Transit Certificate

The nightly batch picks up open amer1transit certificate records and carries them into the bordereau extract.
Finance reconciles the amer1transit certificate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| transit ref | str | 16 |
| status code | code | 3 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| port of loading | str | 5 |
| created by | str | 12 |
| cargo class | code | 4 |
| line count | int | 5 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| sum insured | dec | 15 |

Owner: Claims team.
