# Baltic1Storage Incident

Every change to a baltic1storage incident is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic1storage incident; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| storage ref | str | 12 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |

Owner: Operations team.
