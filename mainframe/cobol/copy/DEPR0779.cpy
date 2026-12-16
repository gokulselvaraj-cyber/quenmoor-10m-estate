      * ==================================================================
      * COPYBOOK : DEPR0779 - NORDIC1REINSURANCE DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPR0779.
           05  DEPR-REC-TYPE        PIC X(2).
           05  DEPR-DEPOT-NO              PIC X(12).
           05  DEPR-REINSURANCE-REF       PIC X(12).
           05  DEPR-INSURED-NAME          PIC X(60).
           05  DEPR-BROKER-REF            PIC X(14).
           05  DEPR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPR-LINE-COUNT            PIC S9(9) COMP.
           05  DEPR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEPR-TREATY-REF            PIC X(12).
           05  DEPR-APPROVED-FLAG         PIC X.
           05  DEPR-PRIORITY              PIC S9(9) COMP.
           05  DEPR-STATUS-CODE           PIC X(3).
           05  DEPR-CONTACT-EMAIL         PIC X(80).
           05  DEPR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEPR-UPDATED-TS            PIC X(26).
           05  DEPR-FILLER          PIC X(37).
