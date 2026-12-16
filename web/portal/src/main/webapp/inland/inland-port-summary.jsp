<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-port-summary: inland port ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Port" />
</jsp:include>
<div class="qnm-page qnm-inland-port">
  <h1>Inland Port</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Port no</th>
      <th>Inland ref</th>
      <th>Remarks</th>
      <th>Updated ts</th>
      <th>Container count</th>
      <th>Contact email</th>
      <th>Approved flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandPortList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.portNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(inlandPort.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(inlandPort.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(inlandPort.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(inlandPort.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(inlandPort.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandPort.updatedTs == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandPort.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(inlandPort.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${inlandPort.portNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-port.port-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(inlandPort.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(inlandPort.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandPort.inlandRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandPort.inlandRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(inlandPort.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
