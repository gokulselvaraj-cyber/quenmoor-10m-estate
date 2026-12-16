      * ==================================================================
      * COPYBOOK : SALB028L - NORDIC BROKER SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALB028L.
           05  SALB-REC-TYPE        PIC X(2).
           05  SALB-SALVAGE-NO            PIC X(12).
           05  SALB-BROKER-REF            PIC X(12).
           05  SALB-CANCELLED-FLAG        PIC X.
           05  SALB-STATUS-CODE           PIC X(3).
           05  SALB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALB-LIEN-FLAG             PIC X.
           05  SALB-SURVEYOR-REF          PIC X(12).
           05  SALB-CREATED-BY            PIC X(12).
           05  SALB-COUNTRY-CODE          PIC X(2).
           05  SALB-VESSEL-NAME           PIC X(40).
           05  SALB-PRIORITY              PIC S9(9) COMP.
           05  SALB-FILLER          PIC X(37).
