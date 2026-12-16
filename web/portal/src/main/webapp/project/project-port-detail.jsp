<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-port-detail: project port for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Project Port" />
</jsp:include>
<div class="qnm-page qnm-project-port">
  <h1>Project Port</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Port no</th>
      <th>Project ref</th>
      <th>Priority</th>
      <th>Broker ref</th>
      <th>Effective date</th>
      <th>Quantity</th>
      <th>Remarks</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${projectPortList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.portNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.remarks}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${projectPort.portNo == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectPort.portNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectPort.countryCode == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectPort.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(projectPort.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${projectPort.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-port.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${projectPort.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-port.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${projectPort.priority gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-port.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectPort.brokerRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectPort.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectPort.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-port.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(projectPort.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${projectPort.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-port.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(projectPort.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${projectPort.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-port.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${projectPort.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-port.treaty-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectPort.settlementDate == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectPort.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(projectPort.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(projectPort.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${projectPort.priority gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-port.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectPort.portOfLoading == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectPort.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectPort.effectiveDate == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectPort.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectPort.brokerRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectPort.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectPort.effectiveDate == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectPort.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectPort.treatyRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectPort.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(projectPort.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:choose>
    <c:when test="${projectPort.priority == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectPort.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectPort.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-port.effective-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectPort.portOfLoading == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectPort.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectPort.priority gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-port.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(projectPort.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:choose>
    <c:when test="${projectPort.countryCode == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectPort.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectPort.countryCode == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectPort.countryCode}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
