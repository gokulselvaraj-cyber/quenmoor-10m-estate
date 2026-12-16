# Emea Storage Invoice

The nightly batch picks up open emea storage invoice records and carries them into the bordereau extract.
Every change to a emea storage invoice is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| storage ref | str | 12 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| expiry date | date | 8 |
| status code | code | 3 |
| rate pct | dec | 7 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |

Owner: Operations team.
