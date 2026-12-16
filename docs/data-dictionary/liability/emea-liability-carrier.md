# Emea Liability Carrier

The nightly batch picks up open emea liability carrier records and carries them into the bordereau extract.
Finance reconciles the emea liability carrier totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| liability ref | str | 12 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| container count | int | 5 |
| treaty ref | str | 12 |
| insured name | str | 60 |
| peril code | code | 4 |
| country code | code | 2 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
