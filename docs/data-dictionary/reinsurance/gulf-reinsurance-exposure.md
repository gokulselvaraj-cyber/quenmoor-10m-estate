# Gulf Reinsurance Exposure

Underwriting authority limits apply to the gulf reinsurance exposure; amounts above the limit go to a referral queue.
Finance reconciles the gulf reinsurance exposure totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| reinsurance ref | str | 16 |
| contact email | str | 80 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| line count | int | 5 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| effective date | date | 8 |

Owner: Reinsurance team.
