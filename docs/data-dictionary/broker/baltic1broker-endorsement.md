# Baltic1Broker Endorsement

The nightly batch picks up open baltic1broker endorsement records and carries them into the bordereau extract.
Every change to a baltic1broker endorsement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| broker ref | str | 10 |
| net amount | dec | 15 |
| created by | str | 12 |
| rate pct | dec | 7 |
| container count | int | 5 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |

Owner: Finance team.
