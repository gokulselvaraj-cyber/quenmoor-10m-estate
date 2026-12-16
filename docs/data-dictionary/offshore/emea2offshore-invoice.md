# Emea2Offshore Invoice

Every change to a emea2offshore invoice is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea2offshore invoice records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| offshore ref | str | 16 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| container count | int | 5 |
| vessel name | str | 40 |
| insured name | str | 60 |
| priority | int | 3 |
| broker ref | str | 14 |
| tax amount | dec | 13 |

Owner: Claims team.
