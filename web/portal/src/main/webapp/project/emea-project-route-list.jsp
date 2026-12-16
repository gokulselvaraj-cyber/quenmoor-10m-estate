<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-project-route-list: emea project route after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Project Route" />
</jsp:include>
<div class="qnm-page qnm-emea-project-route">
  <h1>Emea Project Route</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Route no</th>
      <th>Project ref</th>
      <th>Deductible amount</th>
      <th>Cargo class</th>
      <th>Effective date</th>
      <th>Contact email</th>
      <th>Port of loading</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaProjectRouteList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.routeNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(emeaProjectRoute.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(emeaProjectRoute.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:if test="${emeaProjectRoute.routeNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-project-route.route-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(emeaProjectRoute.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:if test="${emeaProjectRoute.routeNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-project-route.route-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="routeNo">Route no</label>
    <input type="text" id="routeNo" name="routeNo" value="${fn:escapeXml(emeaProjectRoute.routeNo)}" />
    <span class="hint"><fmt:message key="hint.route-no" /></span>
  </div>
  <c:if test="${emeaProjectRoute.projectRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-project-route.project-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(emeaProjectRoute.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${emeaProjectRoute.priority gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-route.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="routeNo">Route no</label>
    <input type="text" id="routeNo" name="routeNo" value="${fn:escapeXml(emeaProjectRoute.routeNo)}" />
    <span class="hint"><fmt:message key="hint.route-no" /></span>
  </div>
  <c:if test="${emeaProjectRoute.priority gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-project-route.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(emeaProjectRoute.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaProjectRoute.cargoClass == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectRoute.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaProjectRoute.perilCode == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectRoute.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaProjectRoute.projectRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-project-route.project-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectRoute.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-project-route.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaProjectRoute.insuredName == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectRoute.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(emeaProjectRoute.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaProjectRoute.priority == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectRoute.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaProjectRoute.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-route.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectRoute.sumInsured gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-project-route.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectRoute.routeNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-project-route.route-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectRoute.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-route.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(emeaProjectRoute.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${emeaProjectRoute.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-project-route.container-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaProjectRoute.sumInsured == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectRoute.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(emeaProjectRoute.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${emeaProjectRoute.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-route.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectRoute.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-project-route.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaProjectRoute.contactEmail == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectRoute.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(emeaProjectRoute.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(emeaProjectRoute.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaProjectRoute.insuredName == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectRoute.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaProjectRoute.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-route.sum-insured.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
