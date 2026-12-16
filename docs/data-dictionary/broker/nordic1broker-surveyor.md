# Nordic1Broker Surveyor

The nightly batch picks up open nordic1broker surveyor records and carries them into the bordereau extract.
Every change to a nordic1broker surveyor is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| broker ref | str | 16 |
| effective date | date | 8 |
| contact email | str | 80 |
| currency code | code | 3 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| container count | int | 5 |
| vessel name | str | 40 |
| lien flag | bool | 1 |

Owner: Claims team.
