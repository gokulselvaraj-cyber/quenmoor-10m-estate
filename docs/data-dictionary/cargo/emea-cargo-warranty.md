# Emea Cargo Warranty

Finance reconciles the emea cargo warranty totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea cargo warranty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| cargo ref | str | 12 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| broker ref | str | 14 |
| priority | int | 3 |
| rate pct | dec | 7 |

Owner: Underwriting team.
