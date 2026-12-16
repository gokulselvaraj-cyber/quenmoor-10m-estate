<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- reinsurance-premium-list: reinsurance premium for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Reinsurance Premium" />
</jsp:include>
<div class="qnm-page qnm-reinsurance-premium">
  <h1>Reinsurance Premium</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Premium no</th>
      <th>Reinsurance ref</th>
      <th>Contact email</th>
      <th>Effective date</th>
      <th>Voyage ref</th>
      <th>Broker ref</th>
      <th>Created by</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${reinsurancePremiumList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.premiumNo}" /></td>
          <td><c:out value="${row.reinsuranceRef}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${reinsurancePremium.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-premium.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${reinsurancePremium.premiumNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-premium.premium-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsurancePremium.contactEmail == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsurancePremium.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${reinsurancePremium.grossAmount == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsurancePremium.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsurancePremium.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-premium.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${reinsurancePremium.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-premium.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${reinsurancePremium.grossWeightKg gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-premium.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${reinsurancePremium.reinsuranceRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-premium.reinsurance-ref.notice" />
    </div>
  </c:if>
  <c:if test="${reinsurancePremium.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-premium.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${reinsurancePremium.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-premium.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsurancePremium.brokerRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsurancePremium.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsurancePremium.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-premium.insured-name.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
