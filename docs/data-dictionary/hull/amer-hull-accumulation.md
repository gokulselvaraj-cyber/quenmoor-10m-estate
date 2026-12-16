# Amer Hull Accumulation

Every change to a amer hull accumulation is written to the audit table with the user id and a timestamp.
The nightly batch picks up open amer hull accumulation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| hull ref | str | 16 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| country code | code | 2 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| effective date | date | 8 |
| reserve amount | dec | 15 |

Owner: Underwriting team.
