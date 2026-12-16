# Baltic Storage Exposure

The nightly batch picks up open baltic storage exposure records and carries them into the bordereau extract.
Every change to a baltic storage exposure is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| storage ref | str | 12 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| net amount | dec | 15 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |

Owner: Claims team.
