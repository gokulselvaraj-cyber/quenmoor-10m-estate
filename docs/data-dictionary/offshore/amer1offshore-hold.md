# Amer1Offshore Hold

Every change to a amer1offshore hold is written to the audit table with the user id and a timestamp.
Finance reconciles the amer1offshore hold totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| offshore ref | str | 12 |
| effective date | date | 8 |
| contact email | str | 80 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| created by | str | 12 |

Owner: Reinsurance team.
