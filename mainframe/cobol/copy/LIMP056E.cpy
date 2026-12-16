      * ==================================================================
      * COPYBOOK : LIMP056E - EMEA1PROJECT LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMP056E.
           05  LIMP-REC-TYPE        PIC X(2).
           05  LIMP-LIMIT-NO              PIC X(12).
           05  LIMP-PROJECT-REF           PIC X(16).
           05  LIMP-PORT-OF-LOADING       PIC X(5).
           05  LIMP-SURVEYOR-REF          PIC X(12).
           05  LIMP-INSURED-NAME          PIC X(60).
           05  LIMP-PERIL-CODE            PIC X(4).
           05  LIMP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LIMP-STATUS-CODE           PIC X(3).
           05  LIMP-TREATY-REF            PIC X(12).
           05  LIMP-REMARKS               PIC X(120).
           05  LIMP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LIMP-FILLER          PIC X(30).
