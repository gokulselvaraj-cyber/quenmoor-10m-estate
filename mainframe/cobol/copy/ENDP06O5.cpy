      * ==================================================================
      * COPYBOOK : ENDP06O5 - NORDIC1PROJECT ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDP06O5.
           05  ENDP-REC-TYPE        PIC X(2).
           05  ENDP-ENDORSEMENT-NO        PIC X(12).
           05  ENDP-PROJECT-REF           PIC X(16).
           05  ENDP-LIEN-FLAG             PIC X.
           05  ENDP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDP-TREATY-REF            PIC X(12).
           05  ENDP-CONTACT-EMAIL         PIC X(80).
           05  ENDP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ENDP-UPDATED-TS            PIC X(26).
           05  ENDP-COUNTRY-CODE          PIC X(2).
           05  ENDP-PORT-OF-DISCHARGE     PIC X(5).
           05  ENDP-BROKER-REF            PIC X(14).
           05  ENDP-STATUS-CODE           PIC X(3).
           05  ENDP-FILLER          PIC X(21).
