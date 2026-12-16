# Gulf Transit Instalment

Every change to a gulf transit instalment is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf transit instalment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| transit ref | str | 12 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| country code | code | 2 |

Owner: Finance team.
