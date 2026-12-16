<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-bordereau-search: fleet bordereau when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Fleet Bordereau" />
</jsp:include>
<div class="qnm-page qnm-fleet-bordereau">
  <h1>Fleet Bordereau</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Bordereau no</th>
      <th>Fleet ref</th>
      <th>Peril code</th>
      <th>Contact email</th>
      <th>Priority</th>
      <th>Gross weight kg</th>
      <th>Status code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${fleetBordereauList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.bordereauNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.statusCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${fleetBordereau.updatedTs == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetBordereau.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(fleetBordereau.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(fleetBordereau.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetBordereau.contactEmail == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetBordereau.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetBordereau.grossWeightKg gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-bordereau.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${fleetBordereau.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-bordereau.container-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetBordereau.bordereauNo == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetBordereau.bordereauNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(fleetBordereau.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${fleetBordereau.bordereauNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-bordereau.bordereau-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(fleetBordereau.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="bordereauNo">Bordereau no</label>
    <input type="text" id="bordereauNo" name="bordereauNo" value="${fn:escapeXml(fleetBordereau.bordereauNo)}" />
    <span class="hint"><fmt:message key="hint.bordereau-no" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetBordereau.perilCode == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetBordereau.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetBordereau.bordereauNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-bordereau.bordereau-no.notice" />
    </div>
  </c:if>
  <c:if test="${fleetBordereau.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-bordereau.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetBordereau.perilCode == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetBordereau.perilCode}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
