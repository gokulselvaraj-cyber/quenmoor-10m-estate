# Levant Reinsurance Voyage

Every change to a levant reinsurance voyage is written to the audit table with the user id and a timestamp.
The nightly batch picks up open levant reinsurance voyage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| reinsurance ref | str | 12 |
| reserve amount | dec | 15 |
| created by | str | 12 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| line count | int | 5 |
| lien flag | bool | 1 |

Owner: Underwriting team.
