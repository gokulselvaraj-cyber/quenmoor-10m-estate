# Levant2Broker Vessel

The nightly batch picks up open levant2broker vessel records and carries them into the bordereau extract.
Finance reconciles the levant2broker vessel totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| broker ref | str | 12 |
| created by | str | 12 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| container count | int | 5 |
| expiry date | date | 8 |
| country code | code | 2 |
| updated ts | ts | 26 |
| quantity | int | 9 |

Owner: Claims team.
