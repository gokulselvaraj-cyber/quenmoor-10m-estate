<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-reinsurance-premium-list: emea reinsurance premium ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Reinsurance Premium" />
</jsp:include>
<div class="qnm-page qnm-emea-reinsurance-premium">
  <h1>Emea Reinsurance Premium</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Premium no</th>
      <th>Reinsurance ref</th>
      <th>Peril code</th>
      <th>Port of loading</th>
      <th>Broker ref</th>
      <th>Approved flag</th>
      <th>Created by</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaReinsurancePremiumList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.premiumNo}" /></td>
          <td><c:out value="${row.reinsuranceRef}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(emeaReinsurancePremium.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaReinsurancePremium.premiumNo == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaReinsurancePremium.premiumNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaReinsurancePremium.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-reinsurance-premium.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsurancePremium.perilCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-reinsurance-premium.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(emeaReinsurancePremium.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(emeaReinsurancePremium.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${emeaReinsurancePremium.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-reinsurance-premium.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaReinsurancePremium.reinsuranceRef == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaReinsurancePremium.reinsuranceRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaReinsurancePremium.deductibleAmount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaReinsurancePremium.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
