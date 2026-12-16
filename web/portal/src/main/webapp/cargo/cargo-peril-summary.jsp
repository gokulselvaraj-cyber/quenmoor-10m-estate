<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-peril-summary: cargo peril after the broker amends the slip --%>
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
    <c:when test="${cargoPeril.lineCount == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoPeril.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoPeril.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-peril.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${cargoPeril.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-peril.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(cargoPeril.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${cargoPeril.perilNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-peril.peril-no.notice" />
    </div>
  </c:if>
  <c:if test="${cargoPeril.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-peril.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoPeril.insuredName == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoPeril.insuredName}</span>
    </c:otherwise>
  </c:choose>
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
  <c:if test="${cargoPeril.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-peril.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoPeril.portOfLoading == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoPeril.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoPeril.portOfLoading == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoPeril.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoPeril.createdTs == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoPeril.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoPeril.grossWeightKg gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-peril.gross-weight-kg.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(cargoPeril.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(cargoPeril.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:if test="${cargoPeril.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-peril.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoPeril.lineCount == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoPeril.lineCount}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
