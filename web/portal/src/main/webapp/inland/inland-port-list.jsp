<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-port-list: inland port for the nightly close --%>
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
  <c:if test="${inlandPort.statusCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-port.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${inlandPort.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-port.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(inlandPort.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${inlandPort.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-port.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${inlandPort.inlandRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-port.inland-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandPort.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-port.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${inlandPort.taxAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-port.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${inlandPort.priority gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-port.priority.notice" />
    </div>
  </c:if>
  <c:if test="${inlandPort.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-port.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandPort.voyageRef == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandPort.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandPort.contactEmail == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandPort.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(inlandPort.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${inlandPort.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-port.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandPort.portNo == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandPort.portNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(inlandPort.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:if test="${inlandPort.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-port.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${inlandPort.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-port.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${inlandPort.expiryDate gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-port.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${inlandPort.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-port.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandPort.expiryDate == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandPort.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandPort.taxAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-port.tax-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandPort.settlementDate == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandPort.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(inlandPort.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(inlandPort.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(inlandPort.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandPort.contactEmail == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandPort.contactEmail}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
