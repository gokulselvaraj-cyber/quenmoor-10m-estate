<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- reinsurance-accumulation-summary: reinsurance accumulation for the nightly close --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Reinsurance Accumulation" />
</jsp:include>
<div class="qnm-page qnm-reinsurance-accumulation">
  <h1>Reinsurance Accumulation</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Accumulation no</th>
      <th>Reinsurance ref</th>
      <th>Country code</th>
      <th>Treaty ref</th>
      <th>Rate pct</th>
      <th>Remarks</th>
      <th>Created ts</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${reinsuranceAccumulationList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.accumulationNo}" /></td>
          <td><c:out value="${row.reinsuranceRef}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(reinsuranceAccumulation.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(reinsuranceAccumulation.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(reinsuranceAccumulation.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${reinsuranceAccumulation.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-accumulation.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceAccumulation.reinsuranceRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-accumulation.reinsurance-ref.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceAccumulation.reinsuranceRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-accumulation.reinsurance-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceAccumulation.statusCode == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceAccumulation.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceAccumulation.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-accumulation.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(reinsuranceAccumulation.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:if test="${reinsuranceAccumulation.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-accumulation.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceAccumulation.containerCount == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceAccumulation.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${reinsuranceAccumulation.remarks == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceAccumulation.remarks}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(reinsuranceAccumulation.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:if test="${reinsuranceAccumulation.statusCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-accumulation.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceAccumulation.reinsuranceRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceAccumulation.reinsuranceRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceAccumulation.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-accumulation.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceAccumulation.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-accumulation.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceAccumulation.remarks == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceAccumulation.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${reinsuranceAccumulation.accumulationNo == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceAccumulation.accumulationNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${reinsuranceAccumulation.remarks == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceAccumulation.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceAccumulation.statusCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-accumulation.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reinsuranceRef">Reinsurance ref</label>
    <input type="text" id="reinsuranceRef" name="reinsuranceRef" value="${fn:escapeXml(reinsuranceAccumulation.reinsuranceRef)}" />
    <span class="hint"><fmt:message key="hint.reinsurance-ref" /></span>
  </div>
  <c:if test="${reinsuranceAccumulation.portOfLoading gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-accumulation.port-of-loading.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceAccumulation.countryCode == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceAccumulation.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="reinsuranceRef">Reinsurance ref</label>
    <input type="text" id="reinsuranceRef" name="reinsuranceRef" value="${fn:escapeXml(reinsuranceAccumulation.reinsuranceRef)}" />
    <span class="hint"><fmt:message key="hint.reinsurance-ref" /></span>
  </div>
  <c:if test="${reinsuranceAccumulation.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-accumulation.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceAccumulation.statusCode == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceAccumulation.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(reinsuranceAccumulation.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(reinsuranceAccumulation.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${reinsuranceAccumulation.accumulationNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-accumulation.accumulation-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(reinsuranceAccumulation.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
