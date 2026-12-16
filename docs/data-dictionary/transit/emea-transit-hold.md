# Emea Transit Hold

The nightly batch picks up open emea transit hold records and carries them into the bordereau extract.
Finance reconciles the emea transit hold totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| transit ref | str | 12 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
