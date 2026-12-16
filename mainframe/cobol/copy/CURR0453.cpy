      * ==================================================================
      * COPYBOOK : CURR0453 - BALTIC REINSURANCE CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURR0453.
           05  CURR-REC-TYPE        PIC X(2).
           05  CURR-CURRENCY-NO           PIC X(12).
           05  CURR-REINSURANCE-REF       PIC X(10).
           05  CURR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURR-CREATED-TS            PIC X(26).
           05  CURR-VOYAGE-REF            PIC X(16).
           05  CURR-CREATED-BY            PIC X(12).
           05  CURR-STATUS-CODE           PIC X(3).
           05  CURR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CURR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURR-PRIORITY              PIC S9(9) COMP.
           05  CURR-SURVEYOR-REF          PIC X(12).
           05  CURR-COUNTRY-CODE          PIC X(2).
           05  CURR-LIEN-FLAG             PIC X.
           05  CURR-BROKER-REF            PIC X(14).
           05  CURR-FILLER          PIC X(31).
