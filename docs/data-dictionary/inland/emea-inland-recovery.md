# Emea Inland Recovery

Underwriting authority limits apply to the emea inland recovery; amounts above the limit go to a referral queue.
Finance reconciles the emea inland recovery totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| inland ref | str | 16 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| effective date | date | 8 |

Owner: Underwriting team.
