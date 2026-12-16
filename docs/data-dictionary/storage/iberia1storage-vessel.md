# Iberia1Storage Vessel

Every change to a iberia1storage vessel is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia1storage vessel; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| storage ref | str | 10 |
| created by | str | 12 |
| container count | int | 5 |
| effective date | date | 8 |
| settlement date | date | 8 |
| expiry date | date | 8 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
