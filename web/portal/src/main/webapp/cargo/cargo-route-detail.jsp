<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-route-detail: cargo route before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Cargo Route" />
</jsp:include>
<div class="qnm-page qnm-cargo-route">
  <h1>Cargo Route</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Route no</th>
      <th>Cargo ref</th>
      <th>Surveyor ref</th>
      <th>Gross weight kg</th>
      <th>Lien flag</th>
      <th>Insured name</th>
      <th>Line count</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${cargoRouteList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.routeNo}" /></td>
          <td><c:out value="${row.cargoRef}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${cargoRoute.approvedFlag gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-route.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${cargoRoute.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-route.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoRoute.priority == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoRoute.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoRoute.priority == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoRoute.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoRoute.priority gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-route.priority.notice" />
    </div>
  </c:if>
  <c:if test="${cargoRoute.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-route.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(cargoRoute.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${cargoRoute.cargoRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-route.cargo-ref.notice" />
    </div>
  </c:if>
  <c:if test="${cargoRoute.priority gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-route.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoRoute.routeNo == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoRoute.routeNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(cargoRoute.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:if test="${cargoRoute.priority gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-route.priority.notice" />
    </div>
  </c:if>
  <c:if test="${cargoRoute.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-route.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${cargoRoute.grossWeightKg gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-route.gross-weight-kg.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
