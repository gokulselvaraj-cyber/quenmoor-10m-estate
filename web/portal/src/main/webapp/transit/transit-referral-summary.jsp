<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-referral-summary: transit referral for the nightly close --%>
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
  <c:choose>
    <c:when test="${transitReferral.brokerRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitReferral.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitReferral.referralNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-referral.referral-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitReferral.countryCode == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitReferral.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitReferral.transitRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-referral.transit-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(transitReferral.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${transitReferral.currencyCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-referral.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitReferral.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-referral.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="referralNo">Referral no</label>
    <input type="text" id="referralNo" name="referralNo" value="${fn:escapeXml(transitReferral.referralNo)}" />
    <span class="hint"><fmt:message key="hint.referral-no" /></span>
  </div>
  <c:if test="${transitReferral.transitRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-referral.transit-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitReferral.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-referral.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitReferral.transitRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitReferral.transitRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitReferral.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-referral.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${transitReferral.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-referral.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitReferral.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-referral.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitReferral.cargoClass == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitReferral.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitReferral.referralNo == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitReferral.referralNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="referralNo">Referral no</label>
    <input type="text" id="referralNo" name="referralNo" value="${fn:escapeXml(transitReferral.referralNo)}" />
    <span class="hint"><fmt:message key="hint.referral-no" /></span>
  </div>
  <c:if test="${transitReferral.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-referral.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitReferral.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-referral.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${transitReferral.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-referral.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitReferral.voyageRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitReferral.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitReferral.insuredName == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitReferral.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitReferral.voyageRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-referral.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitReferral.referralNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-referral.referral-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(transitReferral.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(transitReferral.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${transitReferral.updatedTs gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-referral.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitReferral.updatedTs == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitReferral.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(transitReferral.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${transitReferral.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-referral.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${transitReferral.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-referral.insured-name.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
