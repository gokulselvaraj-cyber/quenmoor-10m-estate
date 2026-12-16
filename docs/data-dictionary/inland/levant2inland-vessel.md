# Levant2Inland Vessel

Every change to a levant2inland vessel is written to the audit table with the user id and a timestamp.
Every change to a levant2inland vessel is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| inland ref | str | 12 |
| country code | code | 2 |
| gross amount | dec | 15 |
| line count | int | 5 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| expiry date | date | 8 |
| peril code | code | 4 |

Owner: Operations team.
