# Amer1Broker Depot

Underwriting authority limits apply to the amer1broker depot; amounts above the limit go to a referral queue.
Finance reconciles the amer1broker depot totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| broker ref | str | 10 |
| rate pct | dec | 7 |
| priority | int | 3 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| peril code | code | 4 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |

Owner: Reinsurance team.
