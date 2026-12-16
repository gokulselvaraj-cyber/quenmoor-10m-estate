<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-container-detail: inland container for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Container" />
</jsp:include>
<div class="qnm-page qnm-inland-container">
  <h1>Inland Container</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Container no</th>
      <th>Inland ref</th>
      <th>Voyage ref</th>
      <th>Deductible amount</th>
      <th>Cargo class</th>
      <th>Gross amount</th>
      <th>Created ts</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandContainerList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.containerNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${inlandContainer.voyageRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-container.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerNo">Container no</label>
    <input type="text" id="containerNo" name="containerNo" value="${fn:escapeXml(inlandContainer.containerNo)}" />
    <span class="hint"><fmt:message key="hint.container-no" /></span>
  </div>
  <c:if test="${inlandContainer.grossAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-container.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${inlandContainer.containerNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-container.container-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(inlandContainer.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${inlandContainer.priority gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-container.priority.notice" />
    </div>
  </c:if>
  <c:if test="${inlandContainer.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-container.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandContainer.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="containerNo">Container no</label>
    <input type="text" id="containerNo" name="containerNo" value="${fn:escapeXml(inlandContainer.containerNo)}" />
    <span class="hint"><fmt:message key="hint.container-no" /></span>
  </div>
  <c:if test="${inlandContainer.containerNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-container.container-no.notice" />
    </div>
  </c:if>
  <c:if test="${inlandContainer.deductibleAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-container.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${inlandContainer.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-container.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${inlandContainer.voyageRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-container.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandContainer.cargoClass == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandContainer.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandContainer.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-container.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandContainer.priority == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandContainer.priority}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(inlandContainer.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(inlandContainer.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(inlandContainer.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="containerNo">Container no</label>
    <input type="text" id="containerNo" name="containerNo" value="${fn:escapeXml(inlandContainer.containerNo)}" />
    <span class="hint"><fmt:message key="hint.container-no" /></span>
  </div>
  <c:if test="${inlandContainer.inlandRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-container.inland-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandContainer.inlandRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-container.inland-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(inlandContainer.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${inlandContainer.cancelledFlag gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-container.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(inlandContainer.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandContainer.priority == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandContainer.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandContainer.containerNo == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandContainer.containerNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandContainer.deductibleAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-container.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${inlandContainer.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-container.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandContainer.inlandRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-container.inland-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(inlandContainer.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
