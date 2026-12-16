# Iberia Reinsurance Vessel

The nightly batch picks up open iberia reinsurance vessel records and carries them into the bordereau extract.
Every change to a iberia reinsurance vessel is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| reinsurance ref | str | 10 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |

Owner: Claims team.
