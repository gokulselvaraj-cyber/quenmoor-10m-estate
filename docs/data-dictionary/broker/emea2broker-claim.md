# Emea2Broker Claim

The nightly batch picks up open emea2broker claim records and carries them into the bordereau extract.
Every change to a emea2broker claim is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| broker ref | str | 16 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| insured name | str | 60 |
| peril code | code | 4 |
| expiry date | date | 8 |
| priority | int | 3 |
| updated ts | ts | 26 |
| country code | code | 2 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |

Owner: Operations team.
