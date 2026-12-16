# Nordic Storage Journal

Every change to a nordic storage journal is written to the audit table with the user id and a timestamp.
The nightly batch picks up open nordic storage journal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| storage ref | str | 12 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| line count | int | 5 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| approved flag | bool | 1 |
| effective date | date | 8 |

Owner: Reinsurance team.
