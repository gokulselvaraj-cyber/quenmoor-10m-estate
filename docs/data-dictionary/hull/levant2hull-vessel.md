# Levant2Hull Vessel

The nightly batch picks up open levant2hull vessel records and carries them into the bordereau extract.
Finance reconciles the levant2hull vessel totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| hull ref | str | 16 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| net amount | dec | 15 |
| insured name | str | 60 |
| container count | int | 5 |
| rate pct | dec | 7 |
| country code | code | 2 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |

Owner: Reinsurance team.
