# Levant2Project Carrier

Underwriting authority limits apply to the levant2project carrier; amounts above the limit go to a referral queue.
Every change to a levant2project carrier is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| project ref | str | 12 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| container count | int | 5 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |
| status code | code | 3 |
| rate pct | dec | 7 |

Owner: Reinsurance team.
