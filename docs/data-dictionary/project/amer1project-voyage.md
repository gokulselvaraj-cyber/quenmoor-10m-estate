# Amer1Project Voyage

Underwriting authority limits apply to the amer1project voyage; amounts above the limit go to a referral queue.
Every change to a amer1project voyage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| project ref | str | 10 |
| line count | int | 5 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| sum insured | dec | 15 |
| peril code | code | 4 |

Owner: Reinsurance team.
