# Reinsurance Condition

The nightly batch picks up open reinsurance condition records and carries them into the bordereau extract.
The nightly batch picks up open reinsurance condition records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| reinsurance ref | str | 10 |
| port of loading | str | 5 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| insured name | str | 60 |
| quantity | int | 9 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |

Owner: Underwriting team.
