<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-recovery-list: transit recovery when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Transit Recovery" />
</jsp:include>
<div class="qnm-page qnm-transit-recovery">
  <h1>Transit Recovery</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Recovery no</th>
      <th>Transit ref</th>
      <th>Insured name</th>
      <th>Broker ref</th>
      <th>Created by</th>
      <th>Country code</th>
      <th>Gross amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${transitRecoveryList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.recoveryNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${transitRecovery.transitRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitRecovery.transitRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitRecovery.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-recovery.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitRecovery.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-recovery.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitRecovery.surveyorRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitRecovery.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitRecovery.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-recovery.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitRecovery.countryCode == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitRecovery.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitRecovery.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-recovery.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${transitRecovery.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-recovery.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(transitRecovery.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${transitRecovery.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-recovery.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${transitRecovery.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-recovery.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitRecovery.countryCode == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitRecovery.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(transitRecovery.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${transitRecovery.insuredName == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitRecovery.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(transitRecovery.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${transitRecovery.quantity gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-recovery.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="recoveryNo">Recovery no</label>
    <input type="text" id="recoveryNo" name="recoveryNo" value="${fn:escapeXml(transitRecovery.recoveryNo)}" />
    <span class="hint"><fmt:message key="hint.recovery-no" /></span>
  </div>
  <c:choose>
    <c:when test="${transitRecovery.insuredName == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitRecovery.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(transitRecovery.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:choose>
    <c:when test="${transitRecovery.createdBy == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitRecovery.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(transitRecovery.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:choose>
    <c:when test="${transitRecovery.lineCount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitRecovery.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitRecovery.grossAmount == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitRecovery.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitRecovery.brokerRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitRecovery.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(transitRecovery.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:if test="${transitRecovery.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-recovery.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${transitRecovery.taxAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-recovery.tax-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(transitRecovery.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <c:if test="${transitRecovery.surveyorRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-recovery.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitRecovery.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-recovery.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitRecovery.transitRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitRecovery.transitRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
