# Emea Cargo Port

The nightly batch picks up open emea cargo port records and carries them into the bordereau extract.
Finance reconciles the emea cargo port totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| cargo ref | str | 16 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |

Owner: Underwriting team.
