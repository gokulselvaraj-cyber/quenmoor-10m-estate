# Amer1Storage Statement

Underwriting authority limits apply to the amer1storage statement; amounts above the limit go to a referral queue.
Every change to a amer1storage statement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| storage ref | str | 10 |
| effective date | date | 8 |
| country code | code | 2 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| container count | int | 5 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| peril code | code | 4 |

Owner: Reinsurance team.
