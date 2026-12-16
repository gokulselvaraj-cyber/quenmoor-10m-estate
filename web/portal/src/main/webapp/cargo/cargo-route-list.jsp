<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-route-list: cargo route for sanction screening --%>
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
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(cargoRoute.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(cargoRoute.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:if test="${cargoRoute.cargoRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-route.cargo-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoRoute.lienFlag == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoRoute.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoRoute.cargoRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-route.cargo-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoRoute.lineCount == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoRoute.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoRoute.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-route.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(cargoRoute.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${cargoRoute.priority gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-route.priority.notice" />
    </div>
  </c:if>
  <c:if test="${cargoRoute.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-route.created-ts.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
