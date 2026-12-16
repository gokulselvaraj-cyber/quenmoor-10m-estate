# Amer Broker Claim

The nightly batch picks up open amer broker claim records and carries them into the bordereau extract.
Every change to a amer broker claim is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| broker ref | str | 12 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| port of loading | str | 5 |

Owner: Underwriting team.
