# Gulf Broker Carrier

Finance reconciles the gulf broker carrier totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf broker carrier; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| broker ref | str | 12 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |

Owner: Underwriting team.
