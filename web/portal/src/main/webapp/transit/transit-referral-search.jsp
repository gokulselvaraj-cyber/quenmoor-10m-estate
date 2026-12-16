<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-referral-search: transit referral once the treaty year rolls over --%>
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
  <c:if test="${transitReferral.transitRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-referral.transit-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(transitReferral.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(transitReferral.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${transitReferral.settlementDate gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-referral.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(transitReferral.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${transitReferral.referralNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-referral.referral-no.notice" />
    </div>
  </c:if>
  <c:if test="${transitReferral.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-referral.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitReferral.countryCode == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitReferral.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitReferral.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-referral.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="referralNo">Referral no</label>
    <input type="text" id="referralNo" name="referralNo" value="${fn:escapeXml(transitReferral.referralNo)}" />
    <span class="hint"><fmt:message key="hint.referral-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(transitReferral.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${transitReferral.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-referral.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${transitReferral.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-referral.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(transitReferral.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:choose>
    <c:when test="${transitReferral.countryCode == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitReferral.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitReferral.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-referral.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(transitReferral.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(transitReferral.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${transitReferral.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-referral.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(transitReferral.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${transitReferral.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-referral.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(transitReferral.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(transitReferral.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(transitReferral.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${transitReferral.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-referral.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitReferral.settlementDate gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-referral.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${transitReferral.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-referral.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(transitReferral.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${transitReferral.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-referral.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitReferral.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-referral.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${transitReferral.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-referral.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(transitReferral.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
