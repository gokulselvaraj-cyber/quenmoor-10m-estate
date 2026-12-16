<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-peril-edit: cargo peril after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Cargo Peril" />
</jsp:include>
<div class="qnm-page qnm-cargo-peril">
  <h1>Cargo Peril</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Peril no</th>
      <th>Cargo ref</th>
      <th>Insured name</th>
      <th>Port of loading</th>
      <th>Status code</th>
      <th>Gross weight kg</th>
      <th>Line count</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${cargoPerilList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.perilNo}" /></td>
          <td><c:out value="${row.cargoRef}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.lineCount}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${cargoPeril.cargoRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoPeril.cargoRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoPeril.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-peril.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(cargoPeril.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${cargoPeril.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-peril.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${cargoPeril.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-peril.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${cargoPeril.grossWeightKg gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-peril.gross-weight-kg.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilNo">Peril no</label>
    <input type="text" id="perilNo" name="perilNo" value="${fn:escapeXml(cargoPeril.perilNo)}" />
    <span class="hint"><fmt:message key="hint.peril-no" /></span>
  </div>
  <c:if test="${cargoPeril.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-peril.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(cargoPeril.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoPeril.grossWeightKg == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoPeril.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
