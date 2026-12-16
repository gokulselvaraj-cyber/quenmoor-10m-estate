# Amer Broker Endorsement

The nightly batch picks up open amer broker endorsement records and carries them into the bordereau extract.
Every change to a amer broker endorsement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| broker ref | str | 16 |
| country code | code | 2 |
| voyage ref | str | 16 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| expiry date | date | 8 |

Owner: Underwriting team.
