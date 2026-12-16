      * ==================================================================
      * COPYBOOK : CERH02BZ - NORDIC HULL CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERH02BZ.
           05  CERH-REC-TYPE        PIC X(2).
           05  CERH-CERTIFICATE-NO        PIC X(12).
           05  CERH-HULL-REF              PIC X(12).
           05  CERH-SURVEYOR-REF          PIC X(12).
           05  CERH-APPROVED-FLAG         PIC X.
           05  CERH-CANCELLED-FLAG        PIC X.
           05  CERH-VOYAGE-REF            PIC X(16).
           05  CERH-CREATED-BY            PIC X(12).
           05  CERH-INSURED-NAME          PIC X(60).
           05  CERH-VESSEL-NAME           PIC X(40).
           05  CERH-STATUS-CODE           PIC X(3).
           05  CERH-CONTACT-EMAIL         PIC X(80).
           05  CERH-LIEN-FLAG             PIC X.
           05  CERH-FILLER          PIC X(39).
