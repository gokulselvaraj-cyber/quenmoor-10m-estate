# Amer1Hull Certificate

Finance reconciles the amer1hull certificate totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer1hull certificate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| hull ref | str | 16 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| net amount | dec | 15 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| created by | str | 12 |

Owner: Claims team.
