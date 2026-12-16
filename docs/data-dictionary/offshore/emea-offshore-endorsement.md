# Emea Offshore Endorsement

The nightly batch picks up open emea offshore endorsement records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea offshore endorsement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| offshore ref | str | 16 |
| status code | code | 3 |
| currency code | code | 3 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| settlement date | date | 8 |
| container count | int | 5 |
| expiry date | date | 8 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| net amount | dec | 15 |

Owner: Reinsurance team.
