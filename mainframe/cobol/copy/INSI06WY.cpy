      * ==================================================================
      * COPYBOOK : INSI06WY - NORDIC1INLAND INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSI06WY.
           05  INSI-REC-TYPE        PIC X(2).
           05  INSI-INSPECTION-NO         PIC X(12).
           05  INSI-INLAND-REF            PIC X(16).
           05  INSI-VOYAGE-REF            PIC X(16).
           05  INSI-INSURED-NAME          PIC X(60).
           05  INSI-SURVEYOR-REF          PIC X(12).
           05  INSI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSI-CONTACT-EMAIL         PIC X(80).
           05  INSI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSI-VESSEL-NAME           PIC X(40).
           05  INSI-CREATED-TS            PIC X(26).
           05  INSI-FILLER          PIC X(26).
