<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-inspection-detail: offshore inspection when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Offshore Inspection" />
</jsp:include>
<div class="qnm-page qnm-offshore-inspection">
  <h1>Offshore Inspection</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Inspection no</th>
      <th>Offshore ref</th>
      <th>Status code</th>
      <th>Line count</th>
      <th>Port of loading</th>
      <th>Country code</th>
      <th>Net amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${offshoreInspectionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.inspectionNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${offshoreInspection.quantity == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreInspection.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreInspection.inspectionNo == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreInspection.inspectionNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreInspection.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-inspection.line-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreInspection.approvedFlag == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreInspection.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreInspection.statusCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-inspection.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreInspection.deductibleAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-inspection.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreInspection.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-inspection.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreInspection.deductibleAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-inspection.deductible-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(offshoreInspection.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${offshoreInspection.inspectionNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-inspection.inspection-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreInspection.inspectionNo == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreInspection.inspectionNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreInspection.portOfLoading gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-inspection.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreInspection.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-inspection.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreInspection.quantity == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreInspection.quantity}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(offshoreInspection.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(offshoreInspection.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${offshoreInspection.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-inspection.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreInspection.approvedFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-inspection.approved-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreInspection.lineCount == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreInspection.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreInspection.createdTs == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreInspection.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreInspection.offshoreRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-inspection.offshore-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(offshoreInspection.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreInspection.netAmount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreInspection.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreInspection.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-inspection.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreInspection.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-inspection.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreInspection.createdTs == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreInspection.createdTs}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
