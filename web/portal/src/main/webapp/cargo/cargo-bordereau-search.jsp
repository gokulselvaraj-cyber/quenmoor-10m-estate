<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-bordereau-search: cargo bordereau so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Cargo Bordereau" />
</jsp:include>
<div class="qnm-page qnm-cargo-bordereau">
  <h1>Cargo Bordereau</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Bordereau no</th>
      <th>Cargo ref</th>
      <th>Deductible amount</th>
      <th>Status code</th>
      <th>Created by</th>
      <th>Cancelled flag</th>
      <th>Updated ts</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${cargoBordereauList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.bordereauNo}" /></td>
          <td><c:out value="${row.cargoRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${cargoBordereau.cargoRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-bordereau.cargo-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoRef">Cargo ref</label>
    <input type="text" id="cargoRef" name="cargoRef" value="${fn:escapeXml(cargoBordereau.cargoRef)}" />
    <span class="hint"><fmt:message key="hint.cargo-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(cargoBordereau.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${cargoBordereau.bordereauNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-bordereau.bordereau-no.notice" />
    </div>
  </c:if>
  <c:if test="${cargoBordereau.cancelledFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-bordereau.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoRef">Cargo ref</label>
    <input type="text" id="cargoRef" name="cargoRef" value="${fn:escapeXml(cargoBordereau.cargoRef)}" />
    <span class="hint"><fmt:message key="hint.cargo-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoBordereau.insuredName == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoBordereau.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoBordereau.updatedTs == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoBordereau.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoBordereau.cargoRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-bordereau.cargo-ref.notice" />
    </div>
  </c:if>
  <c:if test="${cargoBordereau.bordereauNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-bordereau.bordereau-no.notice" />
    </div>
  </c:if>
  <c:if test="${cargoBordereau.cancelledFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-bordereau.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoBordereau.grossWeightKg == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoBordereau.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoBordereau.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-bordereau.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="bordereauNo">Bordereau no</label>
    <input type="text" id="bordereauNo" name="bordereauNo" value="${fn:escapeXml(cargoBordereau.bordereauNo)}" />
    <span class="hint"><fmt:message key="hint.bordereau-no" /></span>
  </div>
  <c:if test="${cargoBordereau.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-bordereau.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoBordereau.grossWeightKg == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoBordereau.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoBordereau.portOfDischarge gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-bordereau.port-of-discharge.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
