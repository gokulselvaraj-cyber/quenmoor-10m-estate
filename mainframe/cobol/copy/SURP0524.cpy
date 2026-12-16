      * ==================================================================
      * COPYBOOK : SURP0524 - EMEA1PROJECT SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURP0524.
           05  SURP-REC-TYPE        PIC X(2).
           05  SURP-SURVEYOR-NO           PIC X(12).
           05  SURP-PROJECT-REF           PIC X(16).
           05  SURP-CANCELLED-FLAG        PIC X.
           05  SURP-INSURED-NAME          PIC X(60).
           05  SURP-VOYAGE-REF            PIC X(16).
           05  SURP-STATUS-CODE           PIC X(3).
           05  SURP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SURP-APPROVED-FLAG         PIC X.
           05  SURP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SURP-PERIL-CODE            PIC X(4).
           05  SURP-FILLER          PIC X(20).
