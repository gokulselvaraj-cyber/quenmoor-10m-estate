# Iberia Transit Rate

The nightly batch picks up open iberia transit rate records and carries them into the bordereau extract.
Finance reconciles the iberia transit rate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| transit ref | str | 12 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| peril code | code | 4 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| net amount | dec | 15 |

Owner: Underwriting team.
