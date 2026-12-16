<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-vessel-list: hull vessel before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Hull Vessel" />
</jsp:include>
<div class="qnm-page qnm-hull-vessel">
  <h1>Hull Vessel</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Vessel no</th>
      <th>Hull ref</th>
      <th>Rate pct</th>
      <th>Gross weight kg</th>
      <th>Created by</th>
      <th>Cancelled flag</th>
      <th>Container count</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${hullVesselList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.vesselNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${hullVessel.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-vessel.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${hullVessel.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-vessel.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${hullVessel.lienFlag gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-vessel.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${hullVessel.hullRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-vessel.hull-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullVessel.cancelledFlag gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-vessel.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullVessel.brokerRef == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullVessel.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullVessel.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-vessel.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(hullVessel.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(hullVessel.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:choose>
    <c:when test="${hullVessel.vesselNo == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullVessel.vesselNo}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
