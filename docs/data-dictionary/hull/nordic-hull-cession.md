# Nordic Hull Cession

The nightly batch picks up open nordic hull cession records and carries them into the bordereau extract.
The nightly batch picks up open nordic hull cession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| hull ref | str | 10 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| settlement date | date | 8 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |

Owner: Claims team.
