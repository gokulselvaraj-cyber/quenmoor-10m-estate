# Amer1Liability Certificate

The amer1liability certificate is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer1liability certificate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| liability ref | str | 16 |
| port of loading | str | 5 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| status code | code | 3 |
| priority | int | 3 |

Owner: Reinsurance team.
