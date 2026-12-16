# Emea Fleet Endorsement

The nightly batch picks up open emea fleet endorsement records and carries them into the bordereau extract.
The emea fleet endorsement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| fleet ref | str | 16 |
| priority | int | 3 |
| created ts | ts | 26 |
| effective date | date | 8 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| net amount | dec | 15 |
| broker ref | str | 14 |

Owner: Underwriting team.
