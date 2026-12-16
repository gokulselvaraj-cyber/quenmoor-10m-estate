<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-endorsement-summary: liability endorsement when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Liability Endorsement" />
</jsp:include>
<div class="qnm-page qnm-liability-endorsement">
  <h1>Liability Endorsement</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Endorsement no</th>
      <th>Liability ref</th>
      <th>Insured name</th>
      <th>Remarks</th>
      <th>Created by</th>
      <th>Net amount</th>
      <th>Country code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${liabilityEndorsementList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.endorsementNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.countryCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${liabilityEndorsement.portOfDischarge == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityEndorsement.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityEndorsement.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-endorsement.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityEndorsement.settlementDate gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-endorsement.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(liabilityEndorsement.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityEndorsement.settlementDate == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityEndorsement.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityEndorsement.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-endorsement.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(liabilityEndorsement.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${liabilityEndorsement.liabilityRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-endorsement.liability-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityEndorsement.remarks == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityEndorsement.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityEndorsement.settlementDate == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityEndorsement.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityEndorsement.endorsementNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-endorsement.endorsement-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(liabilityEndorsement.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${liabilityEndorsement.effectiveDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-endorsement.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(liabilityEndorsement.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(liabilityEndorsement.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:if test="${liabilityEndorsement.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-endorsement.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityEndorsement.effectiveDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-endorsement.effective-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityEndorsement.cancelledFlag == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityEndorsement.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityEndorsement.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-endorsement.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityEndorsement.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-endorsement.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityEndorsement.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-endorsement.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityEndorsement.statusCode == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityEndorsement.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityEndorsement.countryCode == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityEndorsement.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityEndorsement.endorsementNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-endorsement.endorsement-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(liabilityEndorsement.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:if test="${liabilityEndorsement.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-endorsement.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(liabilityEndorsement.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityEndorsement.createdBy == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityEndorsement.createdBy}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
