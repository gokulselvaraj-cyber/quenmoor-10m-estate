      * ==================================================================
      * COPYBOOK : PORR046E - BALTIC REINSURANCE PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORR046E.
           05  PORR-REC-TYPE        PIC X(2).
           05  PORR-PORT-NO               PIC X(12).
           05  PORR-REINSURANCE-REF       PIC X(10).
           05  PORR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PORR-CONTACT-EMAIL         PIC X(80).
           05  PORR-COUNTRY-CODE          PIC X(2).
           05  PORR-SURVEYOR-REF          PIC X(12).
           05  PORR-VESSEL-NAME           PIC X(40).
           05  PORR-LIEN-FLAG             PIC X.
           05  PORR-CREATED-TS            PIC X(26).
           05  PORR-FILLER          PIC X(30).
