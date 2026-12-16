# Nordic Broker Certificate

The nightly batch picks up open nordic broker certificate records and carries them into the bordereau extract.
Every change to a nordic broker certificate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| broker ref | str | 12 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| tax amount | dec | 13 |

Owner: Underwriting team.
