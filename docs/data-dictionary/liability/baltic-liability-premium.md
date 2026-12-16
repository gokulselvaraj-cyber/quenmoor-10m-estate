# Baltic Liability Premium

Finance reconciles the baltic liability premium totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic liability premium; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| liability ref | str | 12 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| sum insured | dec | 15 |

Owner: Claims team.
