# Emea1Marine Claim

The nightly batch picks up open emea1marine claim records and carries them into the bordereau extract.
Every change to a emea1marine claim is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| marine ref | str | 12 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| rate pct | dec | 7 |
| net amount | dec | 15 |
| created by | str | 12 |
| port of loading | str | 5 |
| remarks | str | 120 |
| container count | int | 5 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |

Owner: Reinsurance team.
