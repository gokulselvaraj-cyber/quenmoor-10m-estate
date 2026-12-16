# Amer1Broker Rate

Every change to a amer1broker rate is written to the audit table with the user id and a timestamp.
Finance reconciles the amer1broker rate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| broker ref | str | 10 |
| created by | str | 12 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| expiry date | date | 8 |
| lien flag | bool | 1 |

Owner: Underwriting team.
