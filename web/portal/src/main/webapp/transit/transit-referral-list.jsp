<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-referral-list: transit referral for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Transit Referral" />
</jsp:include>
<div class="qnm-page qnm-transit-referral">
  <h1>Transit Referral</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Referral no</th>
      <th>Transit ref</th>
      <th>Broker ref</th>
      <th>Insured name</th>
      <th>Line count</th>
      <th>Settlement date</th>
      <th>Currency code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${transitReferralList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.referralNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(transitReferral.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:choose>
    <c:when test="${transitReferral.approvedFlag == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitReferral.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitReferral.lienFlag gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-referral.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(transitReferral.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${transitReferral.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-referral.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(transitReferral.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:choose>
    <c:when test="${transitReferral.referralNo == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitReferral.referralNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(transitReferral.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${transitReferral.priority gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-referral.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitReferral.countryCode == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitReferral.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitReferral.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-referral.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${transitReferral.currencyCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-referral.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitReferral.priority gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-referral.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(transitReferral.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(transitReferral.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${transitReferral.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-referral.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${transitReferral.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-referral.approved-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="referralNo">Referral no</label>
    <input type="text" id="referralNo" name="referralNo" value="${fn:escapeXml(transitReferral.referralNo)}" />
    <span class="hint"><fmt:message key="hint.referral-no" /></span>
  </div>
  <c:if test="${transitReferral.approvedFlag gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-referral.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${transitReferral.currencyCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-referral.currency-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitReferral.referralNo == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitReferral.referralNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitReferral.cargoClass == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitReferral.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitReferral.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-referral.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${transitReferral.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-referral.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="referralNo">Referral no</label>
    <input type="text" id="referralNo" name="referralNo" value="${fn:escapeXml(transitReferral.referralNo)}" />
    <span class="hint"><fmt:message key="hint.referral-no" /></span>
  </div>
  <c:choose>
    <c:when test="${transitReferral.transitRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitReferral.transitRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(transitReferral.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(transitReferral.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:choose>
    <c:when test="${transitReferral.currencyCode == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitReferral.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitReferral.transitRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-referral.transit-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitReferral.lineCount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-referral.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${transitReferral.currencyCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-referral.currency-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitReferral.lineCount == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitReferral.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitReferral.lienFlag gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-referral.lien-flag.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
