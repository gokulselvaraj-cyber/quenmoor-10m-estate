<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-port-detail: inland port for sanction screening --%>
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
  <c:if test="${inlandPort.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-port.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(inlandPort.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandPort.createdBy == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandPort.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(inlandPort.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${inlandPort.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-port.tax-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandPort.priority == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandPort.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandPort.contactEmail == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandPort.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandPort.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-port.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${inlandPort.portNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-port.port-no.notice" />
    </div>
  </c:if>
  <c:if test="${inlandPort.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-port.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${inlandPort.remarks gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-port.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandPort.createdBy == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandPort.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(inlandPort.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(inlandPort.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${inlandPort.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-port.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandPort.inlandRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandPort.inlandRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandPort.remarks == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandPort.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandPort.expiryDate gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-port.expiry-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portNo">Port no</label>
    <input type="text" id="portNo" name="portNo" value="${fn:escapeXml(inlandPort.portNo)}" />
    <span class="hint"><fmt:message key="hint.port-no" /></span>
  </div>
  <c:if test="${inlandPort.priority gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-port.priority.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
