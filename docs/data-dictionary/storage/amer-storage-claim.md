# Amer Storage Claim

Every change to a amer storage claim is written to the audit table with the user id and a timestamp.
Every change to a amer storage claim is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| storage ref | str | 12 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Operations team.
