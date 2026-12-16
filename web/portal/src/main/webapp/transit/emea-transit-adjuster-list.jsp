<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-transit-adjuster-list: emea transit adjuster when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Transit Adjuster" />
</jsp:include>
<div class="qnm-page qnm-emea-transit-adjuster">
  <h1>Emea Transit Adjuster</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Adjuster no</th>
      <th>Transit ref</th>
      <th>Lien flag</th>
      <th>Cargo class</th>
      <th>Net amount</th>
      <th>Container count</th>
      <th>Peril code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaTransitAdjusterList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.adjusterNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${emeaTransitAdjuster.transitRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitAdjuster.transitRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(emeaTransitAdjuster.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(emeaTransitAdjuster.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <c:if test="${emeaTransitAdjuster.adjusterNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-transit-adjuster.adjuster-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaTransitAdjuster.statusCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-transit-adjuster.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaTransitAdjuster.transitRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitAdjuster.transitRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaTransitAdjuster.adjusterNo == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaTransitAdjuster.adjusterNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaTransitAdjuster.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-transit-adjuster.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${emeaTransitAdjuster.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-transit-adjuster.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${emeaTransitAdjuster.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-transit-adjuster.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(emeaTransitAdjuster.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(emeaTransitAdjuster.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(emeaTransitAdjuster.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${emeaTransitAdjuster.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-transit-adjuster.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaTransitAdjuster.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-transit-adjuster.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(emeaTransitAdjuster.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
