      * ==================================================================
      * COPYBOOK : SURI05IS - EMEA1INLAND SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURI05IS.
           05  SURI-REC-TYPE        PIC X(2).
           05  SURI-SURVEYOR-NO           PIC X(12).
           05  SURI-INLAND-REF            PIC X(10).
           05  SURI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SURI-TREATY-REF            PIC X(12).
           05  SURI-LIEN-FLAG             PIC X.
           05  SURI-QUANTITY              PIC S9(9) COMP.
           05  SURI-REMARKS               PIC X(120).
           05  SURI-PRIORITY              PIC S9(9) COMP.
           05  SURI-APPROVED-FLAG         PIC X.
           05  SURI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SURI-CONTACT-EMAIL         PIC X(80).
           05  SURI-FILLER          PIC X(20).
