<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-exclusion-list: liability exclusion once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Liability Exclusion" />
</jsp:include>
<div class="qnm-page qnm-liability-exclusion">
  <h1>Liability Exclusion</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Exclusion no</th>
      <th>Liability ref</th>
      <th>Rate pct</th>
      <th>Cancelled flag</th>
      <th>Updated ts</th>
      <th>Settlement date</th>
      <th>Port of loading</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${liabilityExclusionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.exclusionNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${liabilityExclusion.exclusionNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-exclusion.exclusion-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(liabilityExclusion.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(liabilityExclusion.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(liabilityExclusion.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityExclusion.liabilityRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityExclusion.liabilityRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityExclusion.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-exclusion.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(liabilityExclusion.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:if test="${liabilityExclusion.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-exclusion.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityExclusion.cargoClass == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityExclusion.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(liabilityExclusion.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(liabilityExclusion.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <div class="qnm-field">
    <label for="liabilityRef">Liability ref</label>
    <input type="text" id="liabilityRef" name="liabilityRef" value="${fn:escapeXml(liabilityExclusion.liabilityRef)}" />
    <span class="hint"><fmt:message key="hint.liability-ref" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
