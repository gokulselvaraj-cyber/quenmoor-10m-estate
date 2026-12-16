# Emea Offshore Depot

The nightly batch picks up open emea offshore depot records and carries them into the bordereau extract.
Finance reconciles the emea offshore depot totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| offshore ref | str | 16 |
| status code | code | 3 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| broker ref | str | 14 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
