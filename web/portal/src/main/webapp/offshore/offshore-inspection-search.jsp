<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-inspection-search: offshore inspection before it reaches the ledger --%>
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
  <c:if test="${offshoreInspection.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-inspection.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreInspection.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-inspection.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreInspection.createdTs == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreInspection.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreInspection.netAmount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreInspection.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreInspection.approvedFlag == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreInspection.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreInspection.portOfDischarge gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-inspection.port-of-discharge.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(offshoreInspection.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:if test="${offshoreInspection.inspectionNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-inspection.inspection-no.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreInspection.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-inspection.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreInspection.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-inspection.approved-flag.notice" />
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
  <c:if test="${offshoreInspection.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-inspection.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(offshoreInspection.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <div class="qnm-field">
    <label for="offshoreRef">Offshore ref</label>
    <input type="text" id="offshoreRef" name="offshoreRef" value="${fn:escapeXml(offshoreInspection.offshoreRef)}" />
    <span class="hint"><fmt:message key="hint.offshore-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="inspectionNo">Inspection no</label>
    <input type="text" id="inspectionNo" name="inspectionNo" value="${fn:escapeXml(offshoreInspection.inspectionNo)}" />
    <span class="hint"><fmt:message key="hint.inspection-no" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreInspection.portOfLoading == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreInspection.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreInspection.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-inspection.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreInspection.portOfLoading == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreInspection.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreInspection.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-inspection.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreInspection.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-inspection.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreInspection.approvedFlag == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreInspection.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreInspection.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-inspection.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreInspection.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-inspection.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(offshoreInspection.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:if test="${offshoreInspection.deductibleAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-inspection.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreInspection.approvedFlag gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-inspection.approved-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreInspection.insuredName == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreInspection.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(offshoreInspection.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${offshoreInspection.deductibleAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-inspection.deductible-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(offshoreInspection.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
