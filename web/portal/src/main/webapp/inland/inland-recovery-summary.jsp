<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-recovery-summary: inland recovery ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Recovery" />
</jsp:include>
<div class="qnm-page qnm-inland-recovery">
  <h1>Inland Recovery</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Recovery no</th>
      <th>Inland ref</th>
      <th>Currency code</th>
      <th>Country code</th>
      <th>Updated ts</th>
      <th>Effective date</th>
      <th>Tax amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandRecoveryList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.recoveryNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${inlandRecovery.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-recovery.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandRecovery.recoveryNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-recovery.recovery-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(inlandRecovery.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:if test="${inlandRecovery.effectiveDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-recovery.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(inlandRecovery.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandRecovery.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandRecovery.expiryDate == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandRecovery.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandRecovery.cancelledFlag gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-recovery.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${inlandRecovery.recoveryNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-recovery.recovery-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandRecovery.countryCode == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandRecovery.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandRecovery.contactEmail == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandRecovery.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandRecovery.cancelledFlag gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-recovery.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(inlandRecovery.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandRecovery.effectiveDate == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandRecovery.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandRecovery.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-recovery.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(inlandRecovery.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${inlandRecovery.inlandRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-recovery.inland-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandRecovery.surveyorRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandRecovery.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandRecovery.recoveryNo == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandRecovery.recoveryNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandRecovery.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-recovery.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandRecovery.inlandRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandRecovery.inlandRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandRecovery.inlandRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandRecovery.inlandRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandRecovery.brokerRef == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandRecovery.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandRecovery.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-recovery.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(inlandRecovery.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandRecovery.effectiveDate == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandRecovery.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(inlandRecovery.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(inlandRecovery.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandRecovery.ratePct == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandRecovery.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandRecovery.cancelledFlag gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-recovery.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandRecovery.cancelledFlag == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandRecovery.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(inlandRecovery.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${inlandRecovery.currencyCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-recovery.currency-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandRecovery.currencyCode == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandRecovery.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandRecovery.cancelledFlag gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-recovery.cancelled-flag.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
