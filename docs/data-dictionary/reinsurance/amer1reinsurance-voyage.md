# Amer1Reinsurance Voyage

Underwriting authority limits apply to the amer1reinsurance voyage; amounts above the limit go to a referral queue.
The amer1reinsurance voyage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| reinsurance ref | str | 10 |
| insured name | str | 60 |
| priority | int | 3 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| line count | int | 5 |
| rate pct | dec | 7 |
| created by | str | 12 |

Owner: Reinsurance team.
