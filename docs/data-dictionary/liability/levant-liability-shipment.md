# Levant Liability Shipment

The nightly batch picks up open levant liability shipment records and carries them into the bordereau extract.
Finance reconciles the levant liability shipment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| liability ref | str | 12 |
| created ts | ts | 26 |
| line count | int | 5 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| remarks | str | 120 |
| expiry date | date | 8 |
| created by | str | 12 |
| country code | code | 2 |
| port of loading | str | 5 |

Owner: Reinsurance team.
