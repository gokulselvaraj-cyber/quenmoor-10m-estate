# Emea1Offshore Hold

Every change to a emea1offshore hold is written to the audit table with the user id and a timestamp.
Finance reconciles the emea1offshore hold totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| offshore ref | str | 12 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| insured name | str | 60 |
| container count | int | 5 |
| created by | str | 12 |

Owner: Claims team.
